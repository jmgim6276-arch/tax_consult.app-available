#ifndef HISTORICALTAXINCOMECOSTCHAPTER_H
#define HISTORICALTAXINCOMECOSTCHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
struct HistoricalTaxIncomeCostData
{
    bool visible=false,cumulative=false;
    std::vector<ENUM_CWBB_SRCB_SWFX> findings;
    QVector<QStringList> incomeTable,expenseTable;
    QStringList incomeNames,expenseNames;
    QVector<double> incomeComparison,incomeCurrent,expenseComparison,expenseCurrent;
    int incomeSlide=32,expenseSlide=34;
};
class HistoricalTaxIncomeCostChapter
{
public:
    // Original pages 32-44. Rule selection and narrative remain in SWTJ_ZB.
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                          HistoricalTaxIncomeCostData& output,PresentationTemplatePlan& plan,QString& error);
};
#endif
