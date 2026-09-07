#ifndef CJXXTJ_H
#define CJXXTJ_H

#include <QString>
#include <vector>
#include <map>
#include "tlsset.h"
#include "cwtjbase.h"
using namespace std;

class CJxxtj
{
public:
    static bool GenerateReport(vector<JXX_FP_INFO>& vecFPInfo_xx, vector<JXX_FP_INFO>& vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                               QString& strPyPath, QString& strHtmlPath, QString& strError);

    static bool JXX_Whole_FX(vector<JXX_FP_INFO>& vecFPInfo_xx, vector<JXX_FP_INFO>& vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                             vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool SFL_FX(vector<JXX_FP_INFO>& vecFPInfo_xx, vector<JXX_FP_INFO>& vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                       vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool XX_FX(vector<JXX_FP_INFO>& vecFPInfo_xx, ENUM_CWTJ_HY ehy,
                      vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool JX_FX(vector<JXX_FP_INFO>& vecFPInfo_xx, ENUM_CWTJ_HY ehy,
                      vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool XX_SPFX(vector<JXX_FP_INFO>& vecFPInfo_xx, ENUM_CWTJ_HY ehy,
                        vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool JX_SPFX(vector<JXX_FP_INFO>& vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                        vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool XX_ZBFX(vector<JXX_FP_INFO>& vecFPInfo_xx, ENUM_CWTJ_HY ehy,
                        vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool JX_ZBFX(vector<JXX_FP_INFO>& vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                        vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool SPPM(map<QString, double>& mapSP, map<QString, set<QString> >& mapSPFPCount, double djshj,
                     QString strCategoriesName, QString strDataName, QString strBarName, QString strTitleName, QString strXMName,
                     vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    static bool ZBQK(map<QString, double>& mapZB, map<QString, map<QString, double>>& mapZBZS, map<QString, set<QString>>& mapFPCount, double djshj,
                     QString strCategoriesName, QString strBarName, QString strTitleNameZS, QString strTitleName, QString strXMName,
                     vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError);

    static void GetJXSE(vector<JXX_FP_INFO>& vecFPInfo_jx, map<QString, double>& mapJXSE);

    static bool ImportExcel(QString& strFileName, QString& strError);

    static bool ImportExcelWithAllSheet(QString &strFileName, QString strTempFileName, QString& strError);

    static void DeletePython(QString &strPyPath);
};

#endif // CJXXTJ_H
