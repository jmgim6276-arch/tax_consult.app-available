#ifndef HISTORICALEQUITYSOURCE_H
#define HISTORICALEQUITYSOURCE_H

#include "cwtjbase.h"
#include "historicalsmarttaxsupport.h"
using namespace HistoricalSmartTaxSupport;
using namespace std;

enum ENUM_GQTZ_MS
{
    eBJQYSYQFL = 0,
    eGDLMJZ,
    eGQJGZH,
    eDTGQTZ,
};

class HistoricalEquitySource
{
public:
    bool GenerateReport(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bTZGS, QString& strPyPath, QString& strHtmlPath, QString& strError);

    bool CurrentState(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool CurrentFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool GPLPFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool Good(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nMaxIndex, double dMaxBL, double dOtherMaxBL,
              vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool JFWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool DXWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nDXIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool DCWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nDCIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool BYWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nBYBigIndex, int nBYSamllIndex,
              vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool BJWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nBJIndex, vector<int>& vecBJOther,
              vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool SSWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, double dSSMaxBL, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool ZYWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    // 推荐方式
    bool TJFSMax51(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                   vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool TJFSMax55(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                   vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool TJFSMax67(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                   vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool GQTZ(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
              vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);

    bool GDSFFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError);
};

#endif // HISTORICALEQUITYSOURCE_H
