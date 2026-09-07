#ifndef PARSECWTJPDF_H
#define PARSECWTJPDF_H

#include "parsecwtj.h"
#include "poppler-qt5.h"
#include "cwtjbase.h"

class ParseCWTJPDF
{
public:
    static bool ParseZCFZB(QString& strZCFZB, CWBB& cwbb, QString& strError);
    static bool ParseSelectFiles(vector<QString>& vecFileFullPath, vector<CWBB>& vecCWBB, QString& strError);
    static bool GetPDFContent(QString& strPDFPath, CWBB& cwbb, QString& strError);
    static bool GetZCFZB_Content(Poppler::Page *pdfPage, ZCFZB_New &zcfzb, QString &strError);
    static ENUM_CWBB_Type GetCWBBType(Poppler::Page *pdfPage);

    static bool ParseSelectFiles(vector<QString>& vecFileFullPath, vector<CW3B>& vecCW3B, QString& strError);
    static bool GetPDFContent(QString& strPDFPath, CW3B& cw3b, QString& strError);
    static bool GetZCFZB_Content(Poppler::Page* pdfPage, ZCFZB& zcfzb, QString& strError);
    static bool GetLRB_Content(Poppler::Page* pdfPage, LRB& lrb, QString& strError);

    static void InsertItem(ZCFZB_New& zcfzb, vector<ZCFZB_Item>& vecTextItem, double dValue, QRect rectTemp, bool bzc=true, bool bqc=true);
    static bool IsInNumbers(QRect rectTemp, vector<QRect>& vec);
    static void InsertNumber(vector<QRect>& vec, QRect rectTemp);
    static void SortZCFZB(vector<ZCFZB_Item>& vecItem, ZCFZB_New& zcfzb, vector<QRect>& vec);
    static void GetSSQDate(QString strText, QDate& dateStart, QDate& dateEnd);
    static void GetBSRQDate(QString strText, QDate& date);
    static void InsertZCFZBItem(vector<ZCFZB_Item>& vecZCFZB_Item, ZCFZB_Item& item);
    static void SetLeftRightRect(QRect& rectleft, QRect& rectright, QRect& rectTemp);
    static QString GetColonContent(QString& strText); // 得到冒号：后面的内容
    static bool DeleteTextsReturn(QList<Poppler::TextBox*>& texts);
    static bool isInSameRow(QRect& rc1, QRect& rc2);
    static void GetChineseStrHaveSpace(QString& strText, QStringList& lstText);
    static void GetChineseStr(QString& strText, QStringList& lstText);
    static void GetNumberStr(QString& strText, QStringList& lstText);
    static void GetDateStr(QString& strText, QStringList& lstText);
    static void SetDate(QString strDate, QDate& date);
    static void GetZCFZB_Item(QRect& rectTemp, QRect& rectItem, QRect& rectqc, QRect& rectqm, double& dqc, double& dqm, QString& strText);
    static void GetLRB_Item(QRect& rectTemp, QRect& rectItem, QRect& rectbnlj, QRect& rectsnlj, QRect& rectxm, double& dvalue, QString& strText, bool bBQ=true);
};

#endif // PARSECWTJPDF_H
