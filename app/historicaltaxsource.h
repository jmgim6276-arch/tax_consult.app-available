#ifndef HISTORICALTAXSOURCE_H
#define HISTORICALTAXSOURCE_H

#include "parsecwtj.h"
#include <vector>
#include <QColor>
#include "cwtjbase.h"
using namespace std;

class HistoricalTaxSource
{
public:
    static bool GenerateReport(CWBB& cwbb, SWFX_RESULT& swfxresult, bool bHideGSGjz, QString& strPyPath, QString& strHtmlPath, QString& strError,
                               ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GetSFLZB_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError,
                        ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GetWL_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                         ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetWL_Data(QString strName, bool bYuan, bool bSQIsBNLJ, double dyysr, double dValue, double dValue_sq, double dValue_bq,
                           bool& bMinIsSQ, double& dMin, int& nMaxInBQ, int& nMaxInSQ,
                           QStringList& lstLabels, QString& strData, QString& strSQData, QStringList& lstTable, vector<QStringList>& vecTContent, QString& strBFB);

    static bool GetSYZ_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                          ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetSYZ_Data(QString strName, bool bYuan, double dqc, double dqm,
                            bool& bMinIsQC, double& dMin, int& nMaxInQC, int& nMaxInQM,
                            QString& strLabels, QString &strSQData, QString &strBQData, QStringList &lstTable, vector<QStringList> &vecTContent);

    static void GetSYZ_Card(int nChangeCount, int& nUseChangeCount, QStringList& lstFa, vector<QString>& vecAllLine, QStringList lstFX, QString strTitle, QString strSubTitle,
                            QString strColor, QString strDWColor,
                            ENUM_Report_Theme etheme, int nTXType);

    static bool GetZC_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                         ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetZC_Data(QString strName, bool bYuan, double dqc, double dqm,
                           QString& strLabel, QString& strQCData, QString& strQMData, int& n3DIndex, vector<QString>& vecAllChart,
                           vector<double>& vecNumbers, vector<QStringList>& vecTContent);

    static void GetZC_XM(CWBB& cwbb, QString strName, bool bYuan, double dqc, double dqm, int& nCurrentIndex, int nTotalCount, vector<QString>& vecAllLine, int nTXType,
                         ENUM_Report_Theme etheme, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, bool bLastOne=false);

    static bool GetLRCS_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetLRCS_XM(CWBB& cwbb, QString strName, bool bYuan, double dbq, double dsq, int& nCurrentIndex, int nTotalCount, vector<QString>& vecAllLine, QStringList& lstFa,
                           int nContentType, vector<int>& vecColorIndex,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    static void GetLRCS_Data(CWBB& cwbb, QString strName, bool bYuan, double dsq, double dbq,
                             QStringList& lstLabels, QString& strSQ, QString& strBQ, int& nHaveValueCount, vector<QStringList>& vecTContent,
                             double& dTotalSQ, double& dTotalBQ, double& dValue);

    static void GetEnding(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                          ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetEnding_ZB(int& nIndex, QString strName, double dfs, double dqz, vector<int>& vecColorIndex, vector<QString>& vecAllLine, ENUM_Report_Theme etheme);

    static QString GetEnding_Fa(ENUM_SWFX_Part epart);

    static bool GetYJSF_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetYJSF_Card(CWBB& cwbb, bool bYuan, double dValue, double dbq, double dsq, QString strName, vector<QString>& vecAllLine,
                             vector<int>& vecColorIndex, QStringList& lstFa, ENUM_Report_Theme etheme);

    static bool GetSRCBFY_FX(CWBB& cwbb, vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError,
                             ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetSRCBFY_HC(CWBB& cwbb, ENUM_CWBB_SRCB_SWFX esrcbfx, bool bmb, vector<QString>& vecAllLine, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx,
                             bool bLastOne=false);

public:
    static vector<ENUM_SWFX_Part> s_vecPart;
    static SWFX_RESULT s_swfxresult;
};

#endif // HISTORICALTAXSOURCE_H
