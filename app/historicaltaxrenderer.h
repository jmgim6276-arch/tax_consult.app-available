#ifndef HISTORICALTAXRENDERER_H
#define HISTORICALTAXRENDERER_H
#include "cwtjbase.h"
class HistoricalTaxRenderer {
public:
    static bool Build(const CWBB& report, const SWFX_RESULT& result,
                      ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                      ENUM_CWBB_QYLX taxpayerType, ENUM_CWBB_QYSX enterpriseSize, ENUM_CWBB_DQ region,
                      QString& html, QString& error);
};
#endif
