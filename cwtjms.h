#ifndef CWTJMS_H
#define CWTJMS_H

#include <QString>
#include <QStringList>
#include <QColor>
#include <vector>
#include "cwtjbase.h"
using namespace std;

typedef struct _CWTJ_MS_Color2
{
    QColor color1;
    QColor color2;
}CWTJ_MS_Color;

class CWTJ_MS
{
public:
    CWTJ_MS();
    QString GetSlogon();
    QString GetSWSlogon();
    QString GetZTMS(QString& strGS, QString& strBSQ);
    QString GetZTMS();   // 得到总体描述
    QString GetZCFXBT(); // 资产分析的标题
    QString GetZCFrom0(CWBB& cwbb); // 资产从0开始的
    QString GetZCTo0();  // 资产期末变为0，不可能期初期末都为0
    QString GetZCSame(); // 资产期初和期末未发生变动
    QString GetZCDKJ();  // 资产端枯竭
    QString GetZCDFXJ(); // 资产大幅下降
    QString GetZCXZXJ(); // 资产显著下降
    QString GetZCQWXJ(); // 资产轻微下降
    QString GetZCDFSZ(); // 资产大幅上涨
    QString GetZCXZSZ(); // 资产显著上涨
    QString GetZCQWSZ(); // 资产轻微上涨
    QString GetSame();   // 相同的近似表达
    QString GetIncrease(); // 增长的近义词
    QString GetDecrease(); // 减少的近义词
    QString GetChangeTo();
    QString GetIncreaseMS(QString& strName, double dqm, double dqc);
    QString GetDecreaseMS(QString& strName, double dqm, double dqc);
    QString GetTo0MS(QString& strName); // 期末归0的描述
    QString GetDepend1MS(QString& strName); // 全部来自于某1项
    QString GetFD(ENUM_Change_FD fd);
    QString GetDF();
    QString GetXZ();
    QString GetQW();
    QString GetFZTo0();  // 负债期末变为0
    QString GetFZIs0();  // 负债期初期末都为0
    QString GetFZSame(); // 期初期末的负债未发生变动，且都不为0
    QString GetFZDJX();  // 负债端极小
    QString GetFZDFXJ(); // 负债大幅下降
    QString GetFZXZXJ(); // 负债显著下降
    QString GetFZQWXJ(); // 负债轻微下降
    QString GetFZDFSZ(); // 负债大幅上涨
    QString GetFZXZSZ(); // 负债显著上涨
    QString GetFZQWSZ(); // 负债轻微上涨
    //void GetTwoColor(QString& strColor1, QString& strColor2);

private:
    int GetRandomInt(int nMax);

#if 0
    QStringList m_lstZTMS;   // 总体描述
    QStringList m_lstZCFXBT; // 资产分析的标题
    QStringList m_lstZCFrom0; // 资产从0开始
    QStringList m_lstZCTo0;  // 资产变为0
    QStringList m_lstZCSame; // 期初和期末的资产一样，且都不为0
    QStringList m_lstZCDKJ;  // 资产端枯竭
    QStringList m_lstZCDFXJ; // 资产大幅下降
    QStringList m_lstZCXZXJ; // 资产显著下降
    QStringList m_lstZCQWXJ; // 资产轻微下降
    QStringList m_lstZCDFSZ; // 资产大幅上涨
    QStringList m_lstZCXZSZ; // 资产显著上涨
    QStringList m_lstZCQWSZ; // 资产轻微上涨
    QStringList m_lstSame;   // 保持一致
    QStringList m_lstDecrease; // 减少
    QStringList m_lstIncrease; // 增加
    QStringList m_lstChangeTo; // 变化导致
    QStringList m_lstDF;       // 大幅
    QStringList m_lstXZ;       // 显著
    QStringList m_lstQW;       // 轻微
    QStringList m_lstFZTo0;    // 期末负债清零
    QStringList m_lstFZIs0;    // 期初和期末的负债都为0
    QStringList m_lstFZSame;   // 期初和期末的负债一样
    QStringList m_lstFZDJX;    // 负债端极小
    QStringList m_lstFZDFXJ;   // 负债大幅下降
    QStringList m_lstFZXZXJ;   // 负债显著下降
    QStringList m_lstFZQWXJ;   // 负债轻微下降
    QStringList m_lstFZDFSZ;   // 负债大幅上涨
    QStringList m_lstFZXZSZ;   // 负债显著上涨
    QStringList m_lstFZQWSZ;   // 负债轻微上涨
#endif
};

#endif // CWTJMS_H
