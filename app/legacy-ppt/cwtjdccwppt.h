#ifndef CWTJDCCWPPT_H
#define CWTJDCCWPPT_H

#include "parsecwtj.h"
#include <vector>
#include <QColor>
#include "cwtjbase.h"
using namespace std;

class CWTJ_DC_CW_ppt
{
public:
    static double GetMaxMinDif(vector<double> &vec);

    static bool GenerateReport(CWBB& cwbb, CWZT_RESULT& cwztresult, bool bHideGSGjz, QString& strPyPath, QString& strPPTPath, QString& strError,
                               ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenTitle(CWBB& cwbb, bool bHideGSGjz, vector<QString>& vecAllLine, QString& strError);

    static bool GenZCFZB_zzcbh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zzcbh(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zzcbh_gjxm_png(CWBB &cwbb, vector<ZCFZB_Item>& veczc_change, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zzcbh_gjxm(CWBB &cwbb, vector<ZCFZB_Item>& veczc_change, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                                    QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh_zb_png(CWBB &cwbb, bool& bHaveFZZB, double& dldbl, double& dsdbl, double& dzcfzl, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh_zb(CWBB &cwbb, bool& bHaveFZZB, double& dldbl, double& dsdbl, double& dzcfzl,
                                  vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh_gjxm_png(CWBB &cwbb, vector<ZCFZB_Item>& vecfz_change, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_zfzbh_gjxm(CWBB &cwbb, vector<ZCFZB_Item>& vecfz_change, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                                    QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_syzqybh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenZCFZB_syzqybh(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                                 QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenLRB_whole_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenLRB_whole(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                             QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenLRB_srcb_png(CWBB &cwbb, double& dTotalSR, double& dTotalCB, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenLRB_srfx(CWBB &cwbb, double& dTotalSR, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                            QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenLRB_cbfx(CWBB &cwbb, double& dTotalCB, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                            QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static void AddSRCBItem(CWBB& cwbb, QString strName, bool bSQIsBNLJ, bool bYuan, double dbq, double dsq, double dTotal, QStringList& lstTable, vector<QStringList>& vecTContent,
                            ENUM_CWTJ_HY ehy);

    static bool GenLRB_zb(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                          QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenCWZB_fx_png(CWBB &cwbb, vector<QStringList>& vecTContent, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenCWZB_fx(CWBB &cwbb, vector<QStringList>& vecTContent, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                           QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static bool GenSummaryAndEnding(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                                    QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme);

    static CWZT_RESULT s_cwztresult;
};

#endif // CWTJDCCWPPT_H
