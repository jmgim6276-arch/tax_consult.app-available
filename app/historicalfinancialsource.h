#ifndef HISTORICALFINANCIALSOURCE_H
#define HISTORICALFINANCIALSOURCE_H

#include "parsecwtj.h"
#include <vector>
#include <QColor>
#include "cwtjbase.h"
using namespace std;

// 资产负债率、流动比率、速动比率、毛利率、净利率、应收账款周转率、营业费用率、经营活动现金流净额/净利润、存货周转率、销售净利率、费用收入比、投资收益占比、现金留存率、利息保障倍数、净资产收益率、营业利润率
class HistoricalFinancialSource
{
public:
    static bool GenerateReport(CWBB& cwbb, CWZT_RESULT& cwztresult, bool bHideGSGjz, QString& chartSpecification, QString& htmlTemplate, QString& strError,
                               ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 创建表格的样式
    //static void CreateTableCSS(vector<QString>& vecAllChart);

    // 总资产变化情况
    static bool GetZCFZB_zzcbh(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 总负债的变化情况
    static bool GetZCFZB_zfzbh(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 总资产变化中的关键项目变化
    static bool GetZCFZB_zzcbh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 负债中的指标分析
    static bool GetZCFZB_zfzbh_zb(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, bool& bHaveFZZB, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 总负债变化中的关键项目变化
    static bool GetZCFZB_zfzbh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, bool bHaveFZZB, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 所有者权益的指标变化
    static bool GetZCFZB_syzqybh(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 所有者权益的指标变化
    static bool GetZCFZB_syzqybh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的分析
    static bool GetLRB_whole(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的收入和成本组成分析
    static bool GetLRB_srcb(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的收入成本单个指标
    static void AddSRCBItem(CWBB& cwbb, QString strName, bool bSQIsBNLJ, bool bYuan, double dbq, double dsq, double dTotal, QStringList& lstTable, vector<QStringList>& vecTContent,
                            ENUM_CWTJ_HY ehy);

    // 利润表的收入分析
    static bool GetLRB_srfx(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QStringList& lstSR, double dTotalSR, QString& strError,
                            ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的成本分析
    static bool GetLRB_cbfx(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QStringList& lstCB, double dTotalCB, QString& strError,
                            ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的相关指标分析
    static bool GetLRB_zb(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 利润表的指标分析
    static bool GetLRB_zbfx(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 财务指标分析
    static bool GetCWZB_fx(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 财务总结
    static bool GetSummary(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    // 结尾
    static bool GetEnding(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static int s_nMSType;
    static CWZT_RESULT s_cwztresult;

    /*static bool GenerateReport(CW3B& cw3b, QString& strPyPath, QString& strHtmlPath, QString& strError);
    static bool GetZCFZB_ZCMS(CW3B& cw3b, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);*/
};

#endif // HISTORICALFINANCIALSOURCE_H
