#ifndef HISTORICALSMARTTAXSUPPORT_H
#define HISTORICALSMARTTAXSUPPORT_H
#include <QString>
#include <QPointF>
namespace HistoricalSmartTaxSupport {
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
QString GetCutZeroDouble(double dvalue);
void CutDoubleStringTailZero(QString &strDoulbe);
int transformDouble14int(double input);
int transformNumber1dot1(int input, double dxs=1.1);
int findMinNumberWithSameDigits(int input);
int findNumberWithSameFirstDigit(int input, int nSaveDigit=1);
}
#endif
