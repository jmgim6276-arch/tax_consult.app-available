#ifndef HISTORICALCLOSURESOURCE_H
#define HISTORICALCLOSURESOURCE_H

#include "cwtjbase.h"
using namespace std;

class HistoricalClosureSource
{
public:
    bool GenerateReport(double& dhbzj, double& dyszk, double& dch, double& dgdzc, double& dwxzc, double& dqtysk,
                        double& ddqjk, double& dcqjk, double& dyfzk, double& dyfzgxc, double& dyjsf, double& dqtyfk,
                        double& dsszb, double& dzbgj, double& dyygj, double& dwfplr,
                        double& dzchj, double& dfzhj,
                        ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString& strPyPath, QString& strHtmlPath, QString& strError);

    bool ShowAllData(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError);

    bool DealHBZJ(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError); // 货币资金的应对方式
    bool Deal0HBZJ(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError);
    void Get0HBZJItem(QString str, vector<QString>& vecAllLine);
    void Get0HBZJAttention(QString str, vector<QString>& vecAllLine);
    bool DealNHBZJ(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, QString& strError);
    void GetNHBZJItem(int nIndex, QString strTitle, QString strContent, QStringList& lstSubContent, vector<QString>& vecAllLine);
    void GetNHBZJAttention(int nIndex, QString str, vector<QString>& vecAllLine);

    bool DealYSZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealPositiveYSZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealNegativeYSZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealCH(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealGDZC(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealWXZC(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealQTYSK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealPositiveQTYSK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealNegativeQTYSK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealDQJK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealCQJK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealYFZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealPositiveYFZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealNegativeYFZK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealYFZGXC(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealYJSF(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString& strError);
    bool DealPositiveYJSF(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript,
                          ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString& strError);
    bool DealNegativeYJSF(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript,
                          ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString& strError);

    bool DealQTYFK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealPositiveQTYFK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealNegativeQTYFK(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealSSZB(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealZBGJ(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);

    bool DealYYGJAndWFPLR(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealPositiveYYGJAndWFPLR(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
    bool DealNegativeYYGJAndWFPLR(vector<QString>& vecAllChart, vector<QString>& vecAllLine, vector<QString>& vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString& strError);
private:
    double m_dhbzj;
    double m_dyszk;
    double m_dch;
    double m_dgdzc;
    double m_dwxzc;
    double m_dqtysk;
    double m_ddqjk;
    double m_dcqjk;
    double m_dyfzk;
    double m_dyfzgxc;
    double m_dyjsf;
    double m_dqtyfk;
    double m_dsszb;
    double m_dzbgj;
    double m_dyygj;
    double m_dwfplr;
    double m_dzchj;
    double m_dfzhj;
    ENUM_CWBB_QYLX m_eqylx;
    ENUM_CWBB_QYSX m_eqysx;
    //QString m_strSdssl;
};

#endif // HISTORICALCLOSURESOURCE_H
