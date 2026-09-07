#ifndef PARSECWTJ_H
#define PARSECWTJ_H

#include <QString>
#include <vector>
#include <QDate>
#include "app/financialworkbook.h"
#include "cwtjbase.h"
using namespace std;

typedef struct _LRB_Title
{
    QString strName;
    int nrow;
    int ncol;
public:
    _LRB_Title()
    {
        nrow = -1;
        ncol = -1;
    }
}LRB_Title;

typedef struct _ZCFZB_Location
{
    int nrow;
    int ncol;
public:
    _ZCFZB_Location()
    {
        nrow = -1;
        ncol = -1;
    }
    _ZCFZB_Location(int row, int col) : nrow(row), ncol(col)
    {

    }
    _ZCFZB_Location(const _ZCFZB_Location& other) = default;
    _ZCFZB_Location& operator= (const _ZCFZB_Location& other) = default;
}ZCFZB_Location;

class ParseCWTJ
{
public:
    static bool ParseZCFZB(QString& strZCFZB, CWBB& cwbb, QString& strError);
    static bool ParseSelectFiles(vector<QString>& vecFileFullPath, vector<CW3B>& vecCW3B, QString& strError);
    static bool ParseSelectFiles(vector<QString>& vecFileFullPath, vector<CWBB>& vecCWBB, QString& strError);
    static bool ParseSelectFiles(vector<QString>& vecFileFullPath,
                                 vector<CWBB>& vecCWBB,
                                 QString& strError,
                                 FinancialWorkbookReader& reader);
    static ENUM_CWBB_Type GetSheetCWBBType(const FinancialWorksheet* sheet);
    static bool GetZCFZB_Content(const FinancialWorksheet* sheet, ZCFZB& zcfzb, QString& strError);
    static bool GetZCFZB_Content(const FinancialWorksheet* sheet, ZCFZB_New& zcfzb, QString& strError);
    static bool GetLRB_Content(const FinancialWorksheet* sheet, LRB& lrb, QString& strError);
    static bool GetExcelDate(QString strValue, QDate& date);

    static void SetLeftRightLocation(ZCFZB_Location& rectleft, ZCFZB_Location& rectright, ZCFZB_Location rectTemp);
    static void InsertNumber(vector<ZCFZB_Location>& vec, ZCFZB_Location rectTemp);
    static bool IsChineseStr(QString& strValue);
    static void InsertZCFZBItem(vector<ZCFZB_Item> &vecZCFZB_Item, ZCFZB_Item &item);
    static void SortZCFZB(vector<ZCFZB_Item>& vecItem, ZCFZB_New& zcfzb, vector<ZCFZB_Location>& vec);
    static bool IsInNumbers(QRect rectTemp, vector<ZCFZB_Location> &vec);
    static void InsertItem(ZCFZB_New& zcfzb, vector<ZCFZB_Item>& vecTextItem, double dValue, ZCFZB_Location rectTemp, bool bzc=true, bool bqc=true);
};

#endif // PARSECWTJ_H
