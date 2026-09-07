#ifndef TLSSET_H
#define TLSSET_H

#include <QPointF>
#include <QTreeWidgetItem>
#include <vector>

using namespace std;

#define MIN_GRAPHICSVIEW_WIDTH       1024 // 股权设计视图最小宽度
#define MIN_GRAPHICSVIEW_HEIGHT      517  // 股权设计视图最小高度
#define SEPARATE_BETWEEN_IMAGE       50   // 股权设计视图图片放置位置间隔
#define IMAGE_OFFSET                 3    // 股权设计股东图片堆叠位移
#define RECT_SEPARATE_BETWEEN_EDGE   20   // 距离左边边界的距离
#define RECT_SEPARETE_BETWEEN_TOP    160  // 距离上下边界的距离
#define RECT_SEPARETE_BETWEEN_BOTTOM 110
#define ROUNDRECT_HEIGHT             50
#define GD_IMAGE_HEIGHT              105  // 股东身份图片的高度

typedef struct _JXX_FP_INFO
{
    QString strFPDM; // 发票代码
    QString strFPHM; // 发票号码
    QString strSDHM; // 数电发票号码
    QString strXFSBH; // 销方识别号
    QString strXFMC;  // 销方名称
    QString strGFSBH; // 购方识别号
    QString strGFMC;  // 购方名称
    QString strKPRQ;  // 开票日期
    QString strSSFLBM; // 税收分类编码
    QString strTDYWLX; // 特定业务类型
    QString strSPMC;   // 商品名称
    QString strGGXH;   // 规格型号
    QString strDW;     // 单位
    QString strCount;  // 数量
    QString strDJ;     // 单价
    QString strJE;     // 金额
    QString strSL;     // 税率
    QString strSE;     // 税额
    QString strJSHJ;   // 价税合计
    QString strFPLY;   // 发票来源
    QString strFPPZ;   // 发票票种
    QString strFPZT;   // 发票状态
    QString strZSFP;   // 是否正数发票
    QString strFXDJ;   // 风险等级
    QString strKPR;    // 开票人
    QString strBZ;     // 备注
}JXX_FP_INFO;

enum ENUM_SUBDLG_TYPE
{
    eSSGJDlg = 0,
    //eTestDlg,
    eCWTJDlg,
    ePJGLDlg,
    eCSWKDlg,
    eHTXYXZDlg,
    eSPKCDlg,
    eMyDlg,

    eGZCHDlg,
    eLWBCDlg,
    eJJFDlg,
    eGTHDlg,
    eKPJSDlg,
    eKPJDDlg,
    eCGBJDlg,
    eGTHVSGSDlg,
    eJKLXDlg,
    eSFLKZDlg,
    eSFLDSDlg,
    eZFDlg,
    eMFDlg,
    eGQDlg,
    eZCDlg,
    eMMCDlg,
    eCFDlg,
    eGKDlg,
    //eHYSFYJDlg,
    //eTestDlg,
    //eHTXYXZDlg,
    //eYHSDlg,
    //eBSSCDlg,
    //eCWGJXZDlg,
    //eCSSPKDlg,
    eGQSJDlg,
    //eAIDlg,
    eKGSDlg,
    eCZDlg,
    eJZDlg,
    eZXDlg,
    eYLJDlg,
    eLWBCHLWDlg,
    eAllDlg,
};

enum ENUM_PLAIN_TYPE
{
    ePType = 0,
    eStrongType,
    eSpanType
};

typedef struct _ZDGZ_INFO
{
    int nIndex;
    double dyzdgz1;
    double dyzdgz2;
    double dyzdgz3;
    double dyzdgz4;
    double dhzdgz1;
    double dhzdgz2;
    double dhzdgz3;
    double dhzdgz4;
    double dfsydwAvegz;
    double dsydwAvegz;
    double dspgz;
    QString strArea;
public:
    _ZDGZ_INFO()
    {
        nIndex  = 0;
        dyzdgz1 = 0.0;
        dyzdgz2 = 0.0;
        dyzdgz3 = 0.0;
        dyzdgz4 = 0.0;
        dhzdgz1 = 0.0;
        dhzdgz2 = 0.0;
        dhzdgz3 = 0.0;
        dhzdgz4 = 0.0;
        dfsydwAvegz = 0.0;
        dsydwAvegz  = 0.0;
        dspgz       = 0.0;
    }
}ZDGZ_INFO;

typedef struct _YLJ_INFO
{
    int nIndex;
    double dsnjfjs; // 上年计发基数
public:
    _YLJ_INFO()
    {
        nIndex  = 0;
        dsnjfjs = 0.0;
    }
}YLJ_INFO;

typedef struct _SBGJJ_INFO
{
    int    nIndex;         // 顺序
    double dMinSBJS;       // 最低社保基数
    double dMinGJJJS;      // 最低公积金基数
    double dMaxSBJS;       // 最大社保基数
    double dMaxGJJJS;      // 最大公积金基数
    double dYangLaoGRBL;   // 养老个人承担的比例
    double dYangLaoDWBL;   // 养老单位承担的比例
    double dYiLiaoGRBL;    // 医疗个人承担的比例
    double dYiLiaoDWBL;    // 医疗单位承担的比例
    double dShiYeGRBL;     // 失业个人承担比例
    double dShiYeDWBL;     // 失业单位承担比例
    double dGongShangDWBL; // 工伤保险单位承担比例
    double dShengYuDWBL;   // 生育单位承担比例
    double dGJJBL;         // 公积金比例
    double dBCGJJBL;       // 仅在算税时考虑，在后台获取时无此值，都为0
public:
    _SBGJJ_INFO()
    {
        nIndex         = 0;
        dMinSBJS       = 0.0;
        dMinGJJJS      = 0.0;
        dMaxSBJS       = 0.0;
        dMaxGJJJS      = 0.0;
        dYangLaoGRBL   = 0.0;
        dYangLaoDWBL   = 0.0;
        dYiLiaoGRBL    = 0.0;
        dYiLiaoDWBL    = 0.0;
        dShiYeGRBL     = 0.0;
        dShiYeDWBL     = 0.0;
        dGongShangDWBL = 0.0;
        dShengYuDWBL   = 0.0;
        dGJJBL         = 0.0;
        dBCGJJBL       = 0.0;
    }
}SBGJJ_INFO;

typedef struct _CWBB_INFO
{
    QString strName;
    int nBNRow; // 本年的行
    int nBNCol; // 本年的列
    int nBQRow; // 本期的行
    int nBQCol; // 本期的列
public:
    _CWBB_INFO()
    {
        nBNRow = 0;
        nBNCol = 0;
        nBQRow = 0;
        nBQCol = 0;
    }
}CWBB_INFO;

enum ENUM_GD_TYPE
{
    eGD_GR = 0,
    eGD_YXGS,
    eGD_GRDZ,
    eGD_HHQY,
    eGD_none,
};

enum ENUM_GD_COLOR
{
    eGD_White = 0,
    eGD_Green,
    eGD_Red,
};

typedef struct _BJ_OTHER
{
    int nBJOther1Index;
    int nBJOther2Index;
public:
    _BJ_OTHER()
    {
        nBJOther1Index = 0;
        nBJOther2Index = 0;
    }
}BJ_OTHER;

typedef struct _COLLIDES_IMAGE_INFO
{
    ENUM_GD_TYPE eGDType;
    int nIndex;
    QPointF point;
    double dbl;
    bool   bGP; // 是GP还是LP
public:
    _COLLIDES_IMAGE_INFO()
    {
        eGDType = eGD_none;
        nIndex  = -1;
        point   = QPointF(0, 0);
        dbl     = 0.0;
        bGP     = false;
    }
    void Clear()
    {
        eGDType = eGD_none;
        nIndex  = -1;
        point   = QPointF(0, 0);
        dbl     = 0.0;
        bGP     = false;
    }
}COLLIDES_IMAGE_INFO;

enum ENUM_HTXX_FILE_TYPE
{
    eWordHTXX = 0,
    eExcelHTXX,
    ePPTHTXX,
    ePDFHTXX,
    eMoreHTXX,
};

enum ENUM_SHORT_VIDEO_TYPE
{
    eNormalShortVideo = 0,
    eMoreShortVideo,
};

typedef struct _HTXX_FILE_INFO
{
    ENUM_HTXX_FILE_TYPE eFileType;
    QString strType;     // 是什么类型的，即【】中的内容
    QString strFileName; // 带后缀的文件名
    QString strSuffix;   // 后缀
    QString strFilePath; // 完整的路径名
    QString strBaseName; // 不带后缀的名称
    QString strPngPath;
}HTXX_FILE_INFO;

typedef struct _HTXX_INFO
{
    QString strType;       // 是什么类型的，即【】中的内容
    QString strParentName; // 把前面的【】去掉，是什么样的文件夹
    vector<HTXX_FILE_INFO> vecFileInfo;
}HTXX_INFO;

typedef struct _WK_INDEX
{
    int nIndex1;
    int nIndex2;
    int nIndex3;
    int nIndex4;
    int nIndex5;
    int nIndex6;
public:
    _WK_INDEX()
    {
        nIndex1 = 0;
        nIndex2 = 0;
        nIndex3 = 0;
        nIndex4 = 0;
        nIndex5 = 0;
        nIndex6 = 0;
    }
    void clear()
    {
        nIndex1 = 0;
        nIndex2 = 0;
        nIndex3 = 0;
        nIndex4 = 0;
        nIndex5 = 0;
        nIndex6 = 0;
    }
    bool isNull()
    {
        if (nIndex1 == 0)
            return true;
        else
            return false;
    }

    bool operator < (const _WK_INDEX& index) const
    {
        if (this->nIndex1 < index.nIndex1)
            return true;
        else if (this->nIndex1 ==  index.nIndex1)
        {
            if (this->nIndex2 < index.nIndex2)
                return true;
            else if (this->nIndex2 == index.nIndex2)
            {
                if (this->nIndex3 < index.nIndex3)
                    return true;
                else if  (this->nIndex3 == index.nIndex3)
                {
                    if (this->nIndex4 < index.nIndex4)
                        return true;
                    else if (this->nIndex4 == index.nIndex4)
                    {
                        if (this->nIndex5 < index.nIndex5)
                            return true;
                        if (this->nIndex5 == index.nIndex5)
                        {
                            if (this->nIndex6 < index.nIndex6)
                                return true;
                            else
                                return false;
                        }
                        else
                            return false;
                    }
                    else
                        return false;
                }
                else
                    return false;
            }
            else
                return false;
        }
        else
            return false;
    }
}WK_INDEX;

typedef struct _WK_INFO
{
    QString   strLocation;
    QString   strName;
    bool      bFile; // 是文件夹还是文件
    int       nIndex1;
    int       nIndex2;
    int       nIndex3;
    int       nIndex4;
    int       nIndex5;
    int       nIndex6;
    int       nThisIndex;
    bool      bFirstChild; // 如果是子节点，是不是第一个子节点
    QTreeWidgetItem* pItem;
    _WK_INFO* pPrev;   // 同级的上一个
    _WK_INFO* pNext;   // 同级的下一个
    _WK_INFO* pParent; // 上一级
    _WK_INFO* pChild;  // 下一级
public:
    _WK_INFO()
    {
        bFile       = false;
        nIndex1     = 0;
        nIndex2     = 0;
        nIndex3     = 0;
        nIndex4     = 0;
        nIndex5     = 0;
        nIndex6     = 0;
        nThisIndex  = 0; // 当前排行第几
        bFirstChild = false;
        pItem       = NULL;
        pPrev       = NULL;
        pNext       = NULL;
        pParent     = NULL;
        pChild      = NULL;
    }
}WK_INFO;

#if 0
typedef struct _ZCFZB_INFO
{
    double dhbzj_qm; // 货币资金
    double dhbzj_nc;
    double ddqtz_qm; // 短期投资
    double ddqtz_nc;
    double dyspj_qm; // 应收票据
    double dyspj_nc;
    double dyingshouzk_qm; // 应收账款
    double dyingshouzk_nc;
    double dyufuzk_qm; // 预付账款
    double dyufuzk_nc;
    double dysgl_qm; // 应收股利
    double dysgl_nc;
    double dyslx_qm; // 应收利息
    double dyslx_nc;
    double dch_qm;   // 存货
    double dcn_nc;
    double dycl_qm;  // 原材料
    double dycl_nc;
    double dzcp_qm;  // 在产品
    double dzcp_nc;
    double dkcsp_qm; // 库存商品
    double dkcsp_nc;
    double dzzcl_qm; // 周转材料
    double dzzcl_nc;
    double dqtldzc_qm; // 其他流动资产
    double dqtldzc_nc;
    double dldzchj_qm; // 流动资产合计
    double dldzchj_nc;
    double dcqzqtz_qm; // 长期债券投资
    double dcqzqtz_nc;
    double dcqgqtz_qm; // 长期股权投资
    double dcqgqtz_nc;
    double dgdzcyj_qm; // 固定资产原价
    double dgdzcyj_nc;
    double dljzj_qm; // 累计折旧
    double dljzj_nc;
    double dgdzczmjz_qm; // 固定资产账面价值
    double dgdzczmjz_nc;
    double dzjgc_qm; // 在建工程
    double dzjgc_nc;
    double dgcwz_qm; // 工程物资
    double dgcwz_nc;
    double dgdzcql_qm; // 固定资产清理
    double dgdzcql_nc;
    double dscxswzc_qm; // 生产性生物资产
    double dscxswzc_nc;
    double dwxzc_qm; // 无形资产
    double dwxzc_nc;
    double dkfzc_qm; // 开发支出
    double dkfzc_nc;
    double dcqdtfy_qm; // 长期待摊费用
    double dcqdtfy_nc;
    double dqtfldzc_qm; // 其他非流动资产
    double dqtfldzc_nc;
    double dzchj_qm; // 资产合计
    double dzchj_nc;
    double ddqjk_qm; // 短期借款
    double ddqjk_nc;
    double dyfpj_qm; // 应付票据
    double dyfpj_nc;
    double dyingfuzk_qm; // 应付账款
    double dyingfuzk_nc;
    double dyushouzk_qm; // 预收账款
    double dyushouzk_nc;
    double dyfzgxc_qm; // 应付职工薪酬
    double dyfzgxc_nc;
    double dyfsf_qm; // 应交税费
    double dyjsf_nc;
    double dyflx_qm; // 应付利息
    double dyflx_nc;
    double dyflr_qm; // 应付利润
    double dyflr_nc;
    double dqtyfk_qm; // 其他应付款
    double dqtyfk_nc;
    double dqtldfz_qm; // 其他流动负债
    double dqtldfz_nc;
    double dldfzhj_qm; // 流动负债合计
    double dldfzhj_nc;
    double dcqjk_qm; // 长期借款
    double dcqjk_nc;
    double dcqyfk_qm; // 长期应付款
    double dcqyfk_nc;
    double ddysy_qm; // 递延收益
    double ddysy_nc;
    double dqtfldfz_qm; // 其他非流动负债
    double dqtfldfz_nc;
    double dfldfzhj_qm; // 非流动负债合计
    double dfldfzhj_nc;
    double dfzhj_qm; // 负债合计
    double dfzhj_nc;
    double dsszb_qm; // 实收资本
    double dsszb_nc;
    double dzbgj_qm; // 资本公积
    double dzbgj_nc;
    double dyygj_qm; // 盈余公积
    double dyygj_nc;
    double dwfplr_qm; // 未分配利润
    double dwfplr_nc;
    double dsyzqyhj_qm; // 所有者权益合计
    double dsyzqyhj_nc;
    double dfzhsyzqyhj_qm; // 负债和所有者权益合计
    double dfzhsyzqyhj_nc;
public:
    _ZCFZB_INFO()
    {
        dhbzj_qm = 0.0; // 货币资金
        dhbzj_nc = 0.0;
        ddqtz_qm = 0.0; // 短期投资
        ddqtz_nc = 0.0;
        dyspj_qm = 0.0; // 应收票据
        dyspj_nc = 0.0;
        dyingshouzk_qm = 0.0; // 应收账款
        dyingshouzk_nc = 0.0;
        dyufuzk_qm = 0.0; // 预付账款
        dyufuzk_nc = 0.0;
        dysgl_qm = 0.0; // 应收股利
        dysgl_nc = 0.0;
        dyslx_qm = 0.0; // 应收利息
        dyslx_nc = 0.0;
        dch_qm = 0.0;   // 存货
        dcn_nc = 0.0;
        dycl_qm = 0.0;  // 原材料
        dycl_nc = 0.0;
        dzcp_qm = 0.0;  // 在产品
        dzcp_nc = 0.0;
        dkcsp_qm = 0.0; // 库存商品
        dkcsp_nc = 0.0;
        dzzcl_qm = 0.0; // 周转材料
        dzzcl_nc = 0.0;
        dqtldzc_qm = 0.0; // 其他流动资产
        dqtldzc_nc = 0.0;
        dldzchj_qm = 0.0; // 流动资产合计
        dldzchj_nc = 0.0;
        dcqzqtz_qm = 0.0; // 长期债券投资
        dcqzqtz_nc = 0.0;
        dcqgqtz_qm = 0.0; // 长期股权投资
        dcqgqtz_nc = 0.0;
        dgdzcyj_qm = 0.0; // 固定资产原价
        dgdzcyj_nc = 0.0;
        dljzj_qm = 0.0; // 累计折旧
        dljzj_nc = 0.0;
        dgdzczmjz_qm = 0.0; // 固定资产账面价值
        dgdzczmjz_nc = 0.0;
        dzjgc_qm = 0.0; // 在建工程
        dzjgc_nc = 0.0;
        dgcwz_qm = 0.0; // 工程物资
        dgcwz_nc = 0.0;
        dgdzcql_qm = 0.0; // 固定资产清理
        dgdzcql_nc = 0.0;
        dscxswzc_qm = 0.0; // 生产性生物资产
        dscxswzc_nc = 0.0;
        dwxzc_qm = 0.0; // 无形资产
        dwxzc_nc = 0.0;
        dkfzc_qm = 0.0; // 开发支出
        dkfzc_nc = 0.0;
        dcqdtfy_qm = 0.0; // 长期待摊费用
        dcqdtfy_nc = 0.0;
        dqtfldzc_qm = 0.0; // 其他非流动资产
        dqtfldzc_nc = 0.0;
        dzchj_qm = 0.0; // 资产合计
        dzchj_nc = 0.0;
        ddqjk_qm = 0.0; // 短期借款
        ddqjk_nc = 0.0;
        dyfpj_qm = 0.0; // 应付票据
        dyfpj_nc = 0.0;
        dyingfuzk_qm = 0.0; // 应付账款
        dyingfuzk_nc = 0.0;
        dyushouzk_qm = 0.0; // 预收账款
        dyushouzk_nc = 0.0;
        dyfzgxc_qm = 0.0; // 应付职工薪酬
        dyfzgxc_nc = 0.0;
        dyfsf_qm = 0.0; // 应交税费
        dyjsf_nc = 0.0;
        dyflx_qm = 0.0; // 应付利息
        dyflx_nc = 0.0;
        dyflr_qm = 0.0; // 应付利润
        dyflr_nc = 0.0;
        dqtyfk_qm = 0.0; // 其他应付款
        dqtyfk_nc = 0.0;
        dqtldfz_qm = 0.0; // 其他流动负债
        dqtldfz_nc = 0.0;
        dldfzhj_qm = 0.0; // 流动负债合计
        dldfzhj_nc = 0.0;
        dcqjk_qm = 0.0; // 长期借款
        dcqjk_nc = 0.0;
        dcqyfk_qm = 0.0; // 长期应付款
        dcqyfk_nc = 0.0;
        ddysy_qm = 0.0; // 递延收益
        ddysy_nc = 0.0;
        dqtfldfz_qm = 0.0; // 其他非流动负债
        dqtfldfz_nc = 0.0;
        dfldfzhj_qm = 0.0; // 非流动负债合计
        dfldfzhj_nc = 0.0;
        dfzhj_qm = 0.0; // 负债合计
        dfzhj_nc = 0.0;
        dsszb_qm = 0.0; // 实收资本
        dsszb_nc = 0.0;
        dzbgj_qm = 0.0; // 资本公积
        dzbgj_nc = 0.0;
        dyygj_qm = 0.0; // 盈余公积
        dyygj_nc = 0.0;
        dwfplr_qm = 0.0; // 未分配利润
        dwfplr_nc = 0.0;
        dsyzqyhj_qm = 0.0; // 所有者权益合计
        dsyzqyhj_nc = 0.0;
        dfzhsyzqyhj_qm = 0.0; // 负债和所有者权益合计
        dfzhsyzqyhj_nc = 0.0;
    }
}ZCFZB_INFO;

typedef struct _LRB_INFO
{
    double dyysr_lj; // 营业收入
    double dyysr_bq;
    double dyycb_lj; // 营业成本
    double dyycb_bq;
    double dsjjfj_lj; // 税金及附加
    double dsjjfj_bq;
    double dxfs_lj; // 消费税
    double dxfs_bq;
    double dyys_lj; // 营业税
    double dyys_bq;
    double dcswhjss_lj; // 城市维护建设税
    double dcswhjss_bq;
    double dzys_lj; // 资源税
    double dzys_bq;
    double dtdzzs_lj; // 土地增值税
    double dtdzzs_bq;
    double dcztdsyffcsccsyhs_lj; // 城镇土地使用税、房产税、车船税、印花税
    double dcztdsyffcsccsyhs_bq;
    double djyffjkczybcfpwf_lj; // 教育费附加、矿产资源补偿费、排污费
    double djyffjkczybcfpwf_bq;
    double dxsfy_lj; // 销售费用
    double dxsfy_bq;
    double dspwxf_lj; // 商品维修费
    double dspwxf_bq;
    double dggfhywxcf_lj; // 广告费和业务宣传费
    double dggfhywxcf_bq;
    double dglfy_lj; // 管理费用
    double dglfy_bq;
    double dkbf_lj; // 开办费
    double dkbf_bq;
    double dywzdf_lj; // 业务招待费
    double dywzdf_bq;
    double dyjfy_lj; // 研究费用
    double dyjfy_bq;
    double dcwfy_lj; // 财务费用
    double dcwfy_bq;
    double dlxfy_lj; // 利息费用
    double dlxfy_bq;
    double dtzsy_lj; // 投资收益
    double dtzsy_bq;
    double dyylr_lj; // 营业利润
    double dyylr_bq;
    double dyywsr_lj; // 营业外收入
    double dyywsr_bq;
    double dzfbz_lj; // 政府补助
    double dzfbz_bq;
    double dyywzc_lj; // 营业外支出
    double dyywzc_bq;
    double dhzss_lj; // 坏账损失
    double dhzss_bq;
    double dwfshdcqzqtzss_lj; // 无法收回的长期债券投资损失
    double dwfshdcqzqtzss_bq;
    double dwfshdcqgqtzss_lj; // 无法收回的长期股权投资损失
    double dwfshdcqgqtzss_bq;
    double dzrzhdbkklyszcdss_lj; // 自然灾害等不可抗力因素造成的损失
    double dzrzhdbkklyszcdss_bq;
    double dssznj_lj; // 税收滞纳金
    double dssznj_bq;
    double dlrze_lj; // 利润总额
    double dlrze_bq;
    double dsdsfy_lj; // 所得税费用
    double dsdsfy_bq;
    double djlr_lj; // 净利润
    double djlr_bq;
public:
    _LRB_INFO()
    {
        dyysr_lj = 0.0; // 营业收入
        dyysr_bq = 0.0;
        dyycb_lj = 0.0; // 营业成本
        dyycb_bq = 0.0;
        dsjjfj_lj = 0.0; // 税金及附加
        dsjjfj_bq = 0.0;
        dxfs_lj = 0.0; // 消费税
        dxfs_bq = 0.0;
        dyys_lj = 0.0; // 营业税
        dyys_bq = 0.0;
        dcswhjss_lj = 0.0; // 城市维护建设税
        dcswhjss_bq = 0.0;
        dzys_lj = 0.0; // 资源税
        dzys_bq = 0.0;
        dtdzzs_lj = 0.0; // 土地增值税
        dtdzzs_bq = 0.0;
        dcztdsyffcsccsyhs_lj = 0.0; // 城镇土地使用税、房产税、车船税、印花税
        dcztdsyffcsccsyhs_bq = 0.0;
        djyffjkczybcfpwf_lj = 0.0; // 教育费附加、矿产资源补偿费、排污费
        djyffjkczybcfpwf_bq = 0.0;
        dxsfy_lj = 0.0; // 销售费用
        dxsfy_bq = 0.0;
        dspwxf_lj = 0.0; // 商品维修费
        dspwxf_bq = 0.0;
        dggfhywxcf_lj = 0.0; // 广告费和业务宣传费
        dggfhywxcf_bq = 0.0;
        dglfy_lj = 0.0; // 管理费用
        dglfy_bq = 0.0;
        dkbf_lj = 0.0; // 开办费
        dkbf_bq = 0.0;
        dywzdf_lj = 0.0; // 业务招待费
        dywzdf_bq = 0.0;
        dyjfy_lj = 0.0; // 研究费用
        dyjfy_bq = 0.0;
        dcwfy_lj = 0.0; // 财务费用
        dcwfy_bq = 0.0;
        dlxfy_lj = 0.0; // 利息费用
        dlxfy_bq = 0.0;
        dtzsy_lj = 0.0; // 投资收益
        dtzsy_bq = 0.0;
        dyylr_lj = 0.0; // 营业利润
        dyylr_bq = 0.0;
        dyywsr_lj = 0.0; // 营业外收入
        dyywsr_bq = 0.0;
        dzfbz_lj = 0.0; // 政府补助
        dzfbz_bq = 0.0;
        dyywzc_lj = 0.0; // 营业外支出
        dyywzc_bq = 0.0;
        dhzss_lj = 0.0; // 坏账损失
        dhzss_bq = 0.0;
        dwfshdcqzqtzss_lj = 0.0; // 无法收回的长期债券投资损失
        dwfshdcqzqtzss_bq = 0.0;
        dwfshdcqgqtzss_lj = 0.0; // 无法收回的长期股权投资损失
        dwfshdcqgqtzss_bq = 0.0;
        dzrzhdbkklyszcdss_lj = 0.0; // 自然灾害等不可抗力因素造成的损失
        dzrzhdbkklyszcdss_bq = 0.0;
        dssznj_lj = 0.0; // 税收滞纳金
        dssznj_bq = 0.0;
        dlrze_lj = 0.0; // 利润总额
        dlrze_bq = 0.0;
        dsdsfy_lj = 0.0; // 所得税费用
        dsdsfy_bq = 0.0;
        djlr_lj = 0.0; // 净利润
        djlr_bq = 0.0;
    }
}LRB_INFO;

typedef struct _XJLLB_INFO
{

}XJLLB_INFO;
#endif

#endif // TLSSET_H
