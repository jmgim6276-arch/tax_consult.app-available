#ifndef CWTJBASEPPT_H
#define CWTJBASEPPT_H

#include <QString>
#include <QColor>
#include <QDate>
#include <vector>
#include <QRect>
#include <set>
#include "cwtjbase.h"
using namespace std;

class CWTJ_Base_ppt
{
public:
    static QString RiskContinuationFunctions();
    static QString InsertTableFun();

    static QString ReplaceTableContent();

    static QString ModifyRoundedRectangleLength();

    static QString AdjustTableRowHeights();

    static QString ReplaceText(QString strSlideName, QString strMapName);

    static QString ReplaceTextAndSetSize(QString strSlideName, QString strMapName);

    static QString InsertPng(QString strSlideName, QString strPngParaName, double dX, double dY, double dHeight);

    //static QString InsertTableContent(QString strSlideName, QString strTableParaName, vector<QStringList>& vecTContent, QString strColCount);

    static QString DeletePage(int nIndex);

    static QStringList SplitFX(QString& strMS);

    static void FXCL(QString strMapName, QString strFx, ENUM_SW_FXDJ efxdj, int nFirstPageIndex, vector<QString>& vecAllLine, vector<int>& vecDeletePage, bool bHaveTwoNoFX=false);

    static bool GenPngPython(vector<QString>& vecAllChart, QString& strError, QString strEchartsName, QString strPngName);

    static bool GenMatlibPngPython(vector<QString>& vecAllChart, QString& strError, QString strPngName, bool bHolePython=false);

    static void DeletePython(QString& strPyPath);
};

#endif // CWTJBASEPPT_H
